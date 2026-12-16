# Gulf Marine Exclusion

Every change to a gulf marine exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf marine exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Claims team.
