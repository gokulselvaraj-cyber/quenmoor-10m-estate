# Emea Fleet Invoice

The nightly batch picks up open emea fleet invoice records and carries them into the bordereau extract.
Every change to a emea fleet invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Reinsurance team.
