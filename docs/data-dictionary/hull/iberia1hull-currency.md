# Iberia1Hull Currency

Underwriting authority limits apply to the iberia1hull currency; amounts above the limit go to a referral queue.
Finance reconciles the iberia1hull currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
