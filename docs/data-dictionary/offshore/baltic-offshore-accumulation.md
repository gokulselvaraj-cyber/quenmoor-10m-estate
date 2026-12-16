# Baltic Offshore Accumulation

Every change to a baltic offshore accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic offshore accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| cargo class | code | 4 |
| status code | code | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Claims team.
