# Iberia Offshore Route

Finance reconciles the iberia offshore route totals against the ledger at the end of each period.
The nightly batch picks up open iberia offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| effective date | date | 8 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Operations team.
