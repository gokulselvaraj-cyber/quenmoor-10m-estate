# Iberia Liability Rate

Every change to a iberia liability rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia liability rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| net amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Operations team.
