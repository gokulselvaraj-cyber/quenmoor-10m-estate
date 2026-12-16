# Reinsurance Audit

The reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a reinsurance audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
