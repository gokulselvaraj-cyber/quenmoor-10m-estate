# Emea Transit Claim

The emea transit claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea transit claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
