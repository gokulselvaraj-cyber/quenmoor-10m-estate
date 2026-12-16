# Apac Broker Commission

Finance reconciles the apac broker commission totals against the ledger at the end of each period.
The nightly batch picks up open apac broker commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Underwriting team.
