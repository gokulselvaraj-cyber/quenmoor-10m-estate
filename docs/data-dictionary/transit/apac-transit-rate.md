# Apac Transit Rate

Finance reconciles the apac transit rate totals against the ledger at the end of each period.
The nightly batch picks up open apac transit rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Finance team.
