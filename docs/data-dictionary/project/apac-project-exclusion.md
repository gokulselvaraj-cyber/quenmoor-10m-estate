# Apac Project Exclusion

Every change to a apac project exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac project exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Finance team.
