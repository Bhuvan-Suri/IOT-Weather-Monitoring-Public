import Link from "next/link";

export default function Home() {
  return (
    <div>
      <Link 
        href="/location" 
        className="inline-block px-4 py-2 bg-gray-600 text-white font-medium rounded-lg hover:bg-blue-700 transition-colors text-center w-80 mx-auto"
      >
        Go to Locations
      </Link>
    </div>
  );
}
