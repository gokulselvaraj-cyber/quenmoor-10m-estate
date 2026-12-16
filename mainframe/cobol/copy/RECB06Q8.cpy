      * ==================================================================
      * COPYBOOK : RECB06Q8 - NORDIC1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB06Q8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-LINE-COUNT            PIC S9(9) COMP.
           05  RECB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-FILLER          PIC X(24).
