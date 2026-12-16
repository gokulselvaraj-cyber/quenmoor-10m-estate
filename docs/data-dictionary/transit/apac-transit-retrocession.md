# Apac Transit Retrocession

The nightly batch picks up open apac transit retrocession records and carries them into the bordereau extract.
Every change to a apac transit retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
