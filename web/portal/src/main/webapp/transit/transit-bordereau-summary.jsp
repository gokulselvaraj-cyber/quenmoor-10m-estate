<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-bordereau-summary: transit bordereau ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Bordereau" />
</jsp:include>
<div class="qnm-page qnm-transit-bordereau">
  <h1>Transit Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Transit ref</th>
      <th>Treaty ref</th>
      <th>Remarks</th>
      <th>Reserve amount</th>
      <th>Insured name</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitBordereau.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitBordereau.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitBordereau.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitBordereau.bordereauNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${transitBordereau.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitBordereau.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${transitBordereau.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.bordereauNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(transitBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitBordereau.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitBordereau.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitBordereau.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitBordereau.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitBordereau.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
