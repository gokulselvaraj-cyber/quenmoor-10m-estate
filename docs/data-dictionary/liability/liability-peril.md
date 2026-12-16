# Liability Peril

The nightly batch picks up open liability peril records and carries them into the bordereau extract.
Every change to a liability peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| priority | int | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
