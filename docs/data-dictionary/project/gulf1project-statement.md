# Gulf1Project Statement

Underwriting authority limits apply to the gulf1project statement; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1project statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
