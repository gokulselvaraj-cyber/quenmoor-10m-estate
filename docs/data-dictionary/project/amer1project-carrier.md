# Amer1Project Carrier

Every change to a amer1project carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1project carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| created by | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
