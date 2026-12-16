      * ==================================================================
      * COPYBOOK : STAM009X - MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM009X.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(16).
           05  STAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAM-VESSEL-NAME           PIC X(40).
           05  STAM-SURVEYOR-REF          PIC X(12).
           05  STAM-CREATED-TS            PIC X(26).
           05  STAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-STATUS-CODE           PIC X(3).
           05  STAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAM-CONTACT-EMAIL         PIC X(80).
           05  STAM-PORT-OF-LOADING       PIC X(5).
           05  STAM-FILLER          PIC X(37).
