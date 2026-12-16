# Nordic Marine Surveyor

Every change to a nordic marine surveyor is written to the audit table with the user id and a timestamp.
Every change to a nordic marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
