# Apac1Inland Cession

Every change to a apac1inland cession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1inland cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
