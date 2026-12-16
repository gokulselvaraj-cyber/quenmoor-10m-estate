# Amer1Broker Exposure

Finance reconciles the amer1broker exposure totals against the ledger at the end of each period.
The nightly batch picks up open amer1broker exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
