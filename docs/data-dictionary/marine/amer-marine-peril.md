# Amer Marine Peril

Underwriting authority limits apply to the amer marine peril; amounts above the limit go to a referral queue.
Every change to a amer marine peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| country code | code | 2 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Claims team.
