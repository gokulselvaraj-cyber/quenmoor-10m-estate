# Nordic Project Treaty

Every change to a nordic project treaty is written to the audit table with the user id and a timestamp.
The nordic project treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
