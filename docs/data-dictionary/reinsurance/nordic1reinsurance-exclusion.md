# Nordic1Reinsurance Exclusion

Every change to a nordic1reinsurance exclusion is written to the audit table with the user id and a timestamp.
Every change to a nordic1reinsurance exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| country code | code | 2 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
