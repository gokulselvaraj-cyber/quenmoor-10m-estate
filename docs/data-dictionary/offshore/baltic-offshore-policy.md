# Baltic Offshore Policy

The baltic offshore policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
