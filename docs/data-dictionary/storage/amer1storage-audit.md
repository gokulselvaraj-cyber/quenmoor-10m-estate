# Amer1Storage Audit

The nightly batch picks up open amer1storage audit records and carries them into the bordereau extract.
Finance reconciles the amer1storage audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Underwriting team.
