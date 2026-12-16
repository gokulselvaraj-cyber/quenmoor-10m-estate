# Amer Transit Port

Every change to a amer transit port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer transit port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
