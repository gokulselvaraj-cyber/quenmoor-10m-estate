# Gulf Transit Retrocession

The nightly batch picks up open gulf transit retrocession records and carries them into the bordereau extract.
Every change to a gulf transit retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Claims team.
