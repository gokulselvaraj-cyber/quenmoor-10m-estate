      * ==================================================================
      * COPYBOOK : CARF02W8 - IBERIA FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF02W8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(12).
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-PERIL-CODE            PIC X(4).
           05  CARF-TREATY-REF            PIC X(12).
           05  CARF-QUANTITY              PIC S9(9) COMP.
           05  CARF-EXPIRY-DATE           PIC 9(8).
           05  CARF-EXPIRY-DATE-R REDEFINES CARF-EXPIRY-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-CURRENCY-CODE         PIC X(3).
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-LINE-COUNT            PIC S9(9) COMP.
           05  CARF-VESSEL-NAME           PIC X(40).
           05  CARF-EFFECTIVE-DATE        PIC 9(8).
           05  CARF-EFFECTIVE-DATE-R REDEFINES CARF-EFFECTIVE-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARF-FILLER          PIC X(24).
