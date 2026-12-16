# Gulf1Project Binder

The nightly batch picks up open gulf1project binder records and carries them into the bordereau extract.
Every change to a gulf1project binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| contact email | str | 80 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
