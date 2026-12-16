# Iberia Cargo Treaty

Every change to a iberia cargo treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia cargo treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
