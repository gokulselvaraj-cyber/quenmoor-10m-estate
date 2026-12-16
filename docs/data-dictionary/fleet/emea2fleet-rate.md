# Emea2Fleet Rate

Underwriting authority limits apply to the emea2fleet rate; amounts above the limit go to a referral queue.
Finance reconciles the emea2fleet rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Claims team.
