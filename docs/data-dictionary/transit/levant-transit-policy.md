# Levant Transit Policy

The nightly batch picks up open levant transit policy records and carries them into the bordereau extract.
Every change to a levant transit policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Claims team.
