# Iberia1Broker Audit

Every change to a iberia1broker audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Finance team.
