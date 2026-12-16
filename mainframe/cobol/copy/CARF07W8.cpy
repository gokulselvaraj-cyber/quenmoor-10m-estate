      * ==================================================================
      * COPYBOOK : CARF07W8 - GULF1FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF07W8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(16).
           05  CARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARF-CANCELLED-FLAG        PIC X.
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARF-CREATED-TS            PIC X(26).
           05  CARF-FILLER          PIC X(24).
