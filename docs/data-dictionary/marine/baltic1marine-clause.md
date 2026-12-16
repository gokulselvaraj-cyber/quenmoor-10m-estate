# Baltic1Marine Clause

Every change to a baltic1marine clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1marine clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
