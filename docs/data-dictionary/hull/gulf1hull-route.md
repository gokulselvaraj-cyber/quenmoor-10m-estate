# Gulf1Hull Route

Every change to a gulf1hull route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1hull route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| peril code | code | 4 |
| broker ref | str | 14 |
| insured name | str | 60 |
| status code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
