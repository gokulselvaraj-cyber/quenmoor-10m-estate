# Emea1Reinsurance Carrier

Finance reconciles the emea1reinsurance carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1reinsurance carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
