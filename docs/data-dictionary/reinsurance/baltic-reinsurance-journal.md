# Baltic Reinsurance Journal

Every change to a baltic reinsurance journal is written to the audit table with the user id and a timestamp.
Every change to a baltic reinsurance journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
