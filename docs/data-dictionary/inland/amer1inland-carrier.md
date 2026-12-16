# Amer1Inland Carrier

Every change to a amer1inland carrier is written to the audit table with the user id and a timestamp.
Every change to a amer1inland carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Finance team.
