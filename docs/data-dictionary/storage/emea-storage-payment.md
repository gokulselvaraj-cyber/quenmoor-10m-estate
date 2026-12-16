# Emea Storage Payment

The nightly batch picks up open emea storage payment records and carries them into the bordereau extract.
Every change to a emea storage payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
