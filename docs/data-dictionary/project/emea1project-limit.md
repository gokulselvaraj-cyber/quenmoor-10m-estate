# Emea1Project Limit

The nightly batch picks up open emea1project limit records and carries them into the bordereau extract.
Every change to a emea1project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
