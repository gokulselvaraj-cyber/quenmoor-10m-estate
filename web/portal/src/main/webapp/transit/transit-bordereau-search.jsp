<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-bordereau-search: transit bordereau for sanction screening --%>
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
  <c:if test="${transitBordereau.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitBordereau.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitBordereau.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${transitBordereau.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(transitBordereau.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${transitBordereau.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitBordereau.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${transitBordereau.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitBordereau.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBordereau.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitBordereau.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitBordereau.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitBordereau.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitBordereau.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitBordereau.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${transitBordereau.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
