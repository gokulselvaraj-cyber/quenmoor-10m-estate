# Amer1Transit Claim

The nightly batch picks up open amer1transit claim records and carries them into the bordereau extract.
Every change to a amer1transit claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created by | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
