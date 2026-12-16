# Baltic Reinsurance Renewal

Every change to a baltic reinsurance renewal is written to the audit table with the user id and a timestamp.
The baltic reinsurance renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
