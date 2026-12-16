      * ==================================================================
      * COPYBOOK : PREF01CT - APAC FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF01CT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-CANCELLED-FLAG        PIC X.
           05  PREF-TREATY-REF            PIC X(12).
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-SURVEYOR-REF          PIC X(12).
           05  PREF-VESSEL-NAME           PIC X(40).
           05  PREF-LIEN-FLAG             PIC X.
           05  PREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-FILLER          PIC X(21).
