# Baltic Storage Premium

The baltic storage premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic storage premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| broker ref | str | 14 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Underwriting team.
