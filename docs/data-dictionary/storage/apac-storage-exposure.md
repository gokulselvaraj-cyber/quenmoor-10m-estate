# Apac Storage Exposure

Finance reconciles the apac storage exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Underwriting team.
