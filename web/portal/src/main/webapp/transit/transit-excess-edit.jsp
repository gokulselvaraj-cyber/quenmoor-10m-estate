<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-excess-edit: transit excess so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Excess" />
</jsp:include>
<div class="qnm-page qnm-transit-excess">
  <h1>Transit Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Transit ref</th>
      <th>Insured name</th>
      <th>Approved flag</th>
      <th>Deductible amount</th>
      <th>Country code</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitExcess.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitExcess.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExcess.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitExcess.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(transitExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitExcess.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitExcess.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitExcess.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-excess.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExcess.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitExcess.excessNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExcess.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExcess.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExcess.excessNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
