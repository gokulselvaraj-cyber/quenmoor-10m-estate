# Emea Reinsurance Quote

Every change to a emea reinsurance quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea reinsurance quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.
