# Apac1Offshore Container

Every change to a apac1offshore container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
