      * ==================================================================
      * COPYBOOK : WARL01GZ - APAC LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL01GZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(12).
           05  WARL-PORT-OF-DISCHARGE     PIC X(5).
           05  WARL-PRIORITY              PIC S9(9) COMP.
           05  WARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARL-APPROVED-FLAG         PIC X.
           05  WARL-CREATED-TS            PIC X(26).
           05  WARL-BROKER-REF            PIC X(14).
           05  WARL-INSURED-NAME          PIC X(60).
           05  WARL-LINE-COUNT            PIC S9(9) COMP.
           05  WARL-STATUS-CODE           PIC X(3).
           05  WARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARL-REMARKS               PIC X(120).
           05  WARL-FILLER          PIC X(27).
