# Emea2Reinsurance Port

Finance reconciles the emea2reinsurance port totals against the ledger at the end of each period.
The nightly batch picks up open emea2reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Underwriting team.
