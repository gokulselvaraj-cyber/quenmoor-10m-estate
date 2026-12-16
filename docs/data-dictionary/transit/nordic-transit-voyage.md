# Nordic Transit Voyage

Every change to a nordic transit voyage is written to the audit table with the user id and a timestamp.
Every change to a nordic transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
