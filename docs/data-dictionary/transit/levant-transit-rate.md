# Levant Transit Rate

The nightly batch picks up open levant transit rate records and carries them into the bordereau extract.
Finance reconciles the levant transit rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Claims team.
