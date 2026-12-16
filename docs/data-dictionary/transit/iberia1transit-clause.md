# Iberia1Transit Clause

The nightly batch picks up open iberia1transit clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1transit clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
