# Amer1Transit Warranty

Every change to a amer1transit warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1transit warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Operations team.
