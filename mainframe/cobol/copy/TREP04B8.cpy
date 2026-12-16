      * ==================================================================
      * COPYBOOK : TREP04B8 - BALTIC PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP04B8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-PORT-OF-LOADING       PIC X(5).
           05  TREP-PRIORITY              PIC S9(9) COMP.
           05  TREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREP-SURVEYOR-REF          PIC X(12).
           05  TREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREP-PORT-OF-DISCHARGE     PIC X(5).
           05  TREP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREP-CARGO-CLASS           PIC X(4).
           05  TREP-STATUS-CODE           PIC X(3).
           05  TREP-CANCELLED-FLAG        PIC X.
           05  TREP-FILLER          PIC X(36).
