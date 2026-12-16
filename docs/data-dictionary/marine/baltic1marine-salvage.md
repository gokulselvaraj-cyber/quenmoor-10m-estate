# Baltic1Marine Salvage

Underwriting authority limits apply to the baltic1marine salvage; amounts above the limit go to a referral queue.
Every change to a baltic1marine salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Claims team.
