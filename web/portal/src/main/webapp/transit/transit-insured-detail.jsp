<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-insured-detail: transit insured for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Insured" />
</jsp:include>
<div class="qnm-page qnm-transit-insured">
  <h1>Transit Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Transit ref</th>
      <th>Remarks</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Created by</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitInsured.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInsured.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInsured.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.transitRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInsured.transitRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInsured.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(transitInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${transitInsured.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.transitRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInsured.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInsured.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitInsured.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitInsured.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.approvedFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInsured.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInsured.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitInsured.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInsured.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
