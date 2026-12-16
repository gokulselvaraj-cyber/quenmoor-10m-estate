# Emea Fleet Payment

The nightly batch picks up open emea fleet payment records and carries them into the bordereau extract.
The nightly batch picks up open emea fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
