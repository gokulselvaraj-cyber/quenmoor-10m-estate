# Gulf Marine Reconciliation

The nightly batch picks up open gulf marine reconciliation records and carries them into the bordereau extract.
Every change to a gulf marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Underwriting team.
