# Emea2Project Insured

Every change to a emea2project insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2project insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| status code | code | 3 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Claims team.
