# Broker Condition

Finance reconciles the broker condition totals against the ledger at the end of each period.
The nightly batch picks up open broker condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Reinsurance team.
