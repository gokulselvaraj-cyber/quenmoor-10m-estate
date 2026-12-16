# Fleet Depot

Every change to a fleet depot is written to the audit table with the user id and a timestamp.
The nightly batch picks up open fleet depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Finance team.
