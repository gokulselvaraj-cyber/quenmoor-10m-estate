# Nordic Project Manifest

Every change to a nordic project manifest is written to the audit table with the user id and a timestamp.
The nordic project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
