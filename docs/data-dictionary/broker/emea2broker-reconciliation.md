# Emea2Broker Reconciliation

Every change to a emea2broker reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2broker reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
