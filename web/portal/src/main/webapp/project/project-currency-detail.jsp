<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-currency-detail: project currency for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Currency" />
</jsp:include>
<div class="qnm-page qnm-project-currency">
  <h1>Project Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Project ref</th>
      <th>Cargo class</th>
      <th>Port of discharge</th>
      <th>Quantity</th>
      <th>Line count</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectCurrency.projectRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCurrency.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectCurrency.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${projectCurrency.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCurrency.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCurrency.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-currency.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectCurrency.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCurrency.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCurrency.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-currency.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectCurrency.currencyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCurrency.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-currency.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectCurrency.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-currency.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
