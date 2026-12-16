      * ==================================================================
      * COPYBOOK : TARF01X5 - AMER FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF01X5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(16).
           05  TARF-CONTACT-EMAIL         PIC X(80).
           05  TARF-REMARKS               PIC X(120).
           05  TARF-UPDATED-TS            PIC X(26).
           05  TARF-PRIORITY              PIC S9(9) COMP.
           05  TARF-LINE-COUNT            PIC S9(9) COMP.
           05  TARF-BROKER-REF            PIC X(14).
           05  TARF-PERIL-CODE            PIC X(4).
           05  TARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARF-VESSEL-NAME           PIC X(40).
           05  TARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-FILLER          PIC X(33).
