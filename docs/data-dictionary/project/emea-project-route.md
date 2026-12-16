# Emea Project Route

Finance reconciles the emea project route totals against the ledger at the end of each period.
The nightly batch picks up open emea project route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Claims team.
