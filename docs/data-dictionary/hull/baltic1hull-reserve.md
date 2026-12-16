# Baltic1Hull Reserve

Every change to a baltic1hull reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1hull reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| priority | int | 3 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
