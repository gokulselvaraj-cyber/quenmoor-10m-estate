# Emea2Fleet Recovery

Underwriting authority limits apply to the emea2fleet recovery; amounts above the limit go to a referral queue.
Finance reconciles the emea2fleet recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Underwriting team.
