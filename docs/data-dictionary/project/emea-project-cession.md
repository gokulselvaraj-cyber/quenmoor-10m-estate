# Emea Project Cession

The nightly batch picks up open emea project cession records and carries them into the bordereau extract.
Every change to a emea project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Finance team.
