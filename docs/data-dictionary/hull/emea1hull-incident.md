# Emea1Hull Incident

The nightly batch picks up open emea1hull incident records and carries them into the bordereau extract.
Every change to a emea1hull incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
