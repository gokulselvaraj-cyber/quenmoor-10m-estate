<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-surveyor-edit: transit surveyor for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Surveyor" />
</jsp:include>
<div class="qnm-page qnm-transit-surveyor">
  <h1>Transit Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Transit ref</th>
      <th>Deductible amount</th>
      <th>Rate pct</th>
      <th>Gross amount</th>
      <th>Approved flag</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitSurveyor.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitSurveyor.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitSurveyor.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-surveyor.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitSurveyor.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${transitSurveyor.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitSurveyor.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitSurveyor.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitSurveyor.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitSurveyor.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${transitSurveyor.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-surveyor.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-surveyor.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitSurveyor.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${transitSurveyor.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-surveyor.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-surveyor.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.surveyorNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-surveyor.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSurveyor.perilCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitSurveyor.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitSurveyor.surveyorNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-surveyor.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-surveyor.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSurveyor.deductibleAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitSurveyor.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitSurveyor.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(transitSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitSurveyor.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitSurveyor.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${transitSurveyor.surveyorNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitSurveyor.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-surveyor.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSurveyor.transitRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSurveyor.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitSurveyor.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
