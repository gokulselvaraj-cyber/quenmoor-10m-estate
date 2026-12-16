# Apac1Storage Quote

Every change to a apac1storage quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1storage quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Claims team.
