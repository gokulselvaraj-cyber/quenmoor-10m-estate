# Gulf1Fleet Manifest

Every change to a gulf1fleet manifest is written to the audit table with the user id and a timestamp.
The gulf1fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Finance team.
