# Nordic1Liability Claim

The nightly batch picks up open nordic1liability claim records and carries them into the bordereau extract.
Every change to a nordic1liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Reinsurance team.
