# Emea1Cargo Manifest

Underwriting authority limits apply to the emea1cargo manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1cargo manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Underwriting team.
