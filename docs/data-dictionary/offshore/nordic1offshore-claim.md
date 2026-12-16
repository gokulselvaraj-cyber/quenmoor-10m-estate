# Nordic1Offshore Claim

The nightly batch picks up open nordic1offshore claim records and carries them into the bordereau extract.
Every change to a nordic1offshore claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| contact email | str | 80 |
| priority | int | 3 |
| country code | code | 2 |
| container count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
