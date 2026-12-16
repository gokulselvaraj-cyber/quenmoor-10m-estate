# Apac Storage Insured

The nightly batch picks up open apac storage insured records and carries them into the bordereau extract.
Every change to a apac storage insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| net amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| currency code | code | 3 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
