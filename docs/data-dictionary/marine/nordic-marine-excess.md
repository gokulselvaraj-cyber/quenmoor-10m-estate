# Nordic Marine Excess

The nordic marine excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic marine excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
