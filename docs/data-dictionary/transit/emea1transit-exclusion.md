# Emea1Transit Exclusion

Underwriting authority limits apply to the emea1transit exclusion; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1transit exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
