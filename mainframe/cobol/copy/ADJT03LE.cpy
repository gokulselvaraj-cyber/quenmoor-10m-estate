      * ==================================================================
      * COPYBOOK : ADJT03LE - GULF TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT03LE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(16).
           05  ADJT-LINE-COUNT            PIC S9(9) COMP.
           05  ADJT-VESSEL-NAME           PIC X(40).
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-REMARKS               PIC X(120).
           05  ADJT-CONTACT-EMAIL         PIC X(80).
           05  ADJT-QUANTITY              PIC S9(9) COMP.
           05  ADJT-CANCELLED-FLAG        PIC X.
           05  ADJT-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJT-FILLER          PIC X(18).
