# Gulf Transit Document

The nightly batch picks up open gulf transit document records and carries them into the bordereau extract.
Every change to a gulf transit document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
