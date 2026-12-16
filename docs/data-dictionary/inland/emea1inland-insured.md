# Emea1Inland Insured

The nightly batch picks up open emea1inland insured records and carries them into the bordereau extract.
Every change to a emea1inland insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| status code | code | 3 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Claims team.
