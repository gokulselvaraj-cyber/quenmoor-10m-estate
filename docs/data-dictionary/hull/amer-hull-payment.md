# Amer Hull Payment

Every change to a amer hull payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer hull payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
