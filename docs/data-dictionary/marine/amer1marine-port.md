# Amer1Marine Port

Every change to a amer1marine port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1marine port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Operations team.
