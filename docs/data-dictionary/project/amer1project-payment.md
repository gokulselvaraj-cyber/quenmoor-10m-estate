# Amer1Project Payment

Underwriting authority limits apply to the amer1project payment; amounts above the limit go to a referral queue.
Finance reconciles the amer1project payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Reinsurance team.
