# Nordic Reinsurance Endorsement

The nordic reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| line count | int | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
