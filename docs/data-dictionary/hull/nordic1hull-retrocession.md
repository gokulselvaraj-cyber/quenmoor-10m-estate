# Nordic1Hull Retrocession

Underwriting authority limits apply to the nordic1hull retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1hull retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
