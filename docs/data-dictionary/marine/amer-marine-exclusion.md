# Amer Marine Exclusion

Every change to a amer marine exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer marine exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| peril code | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
