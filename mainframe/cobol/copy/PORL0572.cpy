      * ==================================================================
      * COPYBOOK : PORL0572 - EMEA1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL0572.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(16).
           05  PORL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-SETTLEMENT-DATE       PIC 9(8).
           05  PORL-SETTLEMENT-DATE-R REDEFINES PORL-SETTLEMENT-DATE.
               10  PORL-YYYY  PIC 9(4).
               10  PORL-MM    PIC 99.
               10  PORL-DD    PIC 99.
           05  PORL-PRIORITY              PIC S9(9) COMP.
           05  PORL-TREATY-REF            PIC X(12).
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-CONTACT-EMAIL         PIC X(80).
           05  PORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORL-FILLER          PIC X(30).
