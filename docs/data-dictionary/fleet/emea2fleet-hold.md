# Emea2Fleet Hold

Finance reconciles the emea2fleet hold totals against the ledger at the end of each period.
The nightly batch picks up open emea2fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |

Owner: Reinsurance team.
