<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-excess-list: emea reinsurance excess when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Excess" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-excess">
  <h1>Emea Reinsurance Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Reinsurance ref</th>
      <th>Approved flag</th>
      <th>Effective date</th>
      <th>Line count</th>
      <th>Surveyor ref</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaReinsuranceExcess.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaReinsuranceExcess.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(emeaReinsuranceExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaReinsuranceExcess.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaReinsuranceExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaReinsuranceExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceExcess.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceExcess.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-excess.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceExcess.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-excess.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaReinsuranceExcess.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaReinsuranceExcess.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-excess.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaReinsuranceExcess.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaReinsuranceExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.netAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceExcess.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-excess.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaReinsuranceExcess.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaReinsuranceExcess.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaReinsuranceExcess.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-excess.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceExcess.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceExcess.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceExcess.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-excess.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceExcess.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-excess.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
