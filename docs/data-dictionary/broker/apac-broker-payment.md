# Apac Broker Payment

The nightly batch picks up open apac broker payment records and carries them into the bordereau extract.
Every change to a apac broker payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
