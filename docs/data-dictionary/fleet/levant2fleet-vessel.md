# Levant2Fleet Vessel

Underwriting authority limits apply to the levant2fleet vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2fleet vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
