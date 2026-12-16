<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-reserve-summary: transit reserve when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Reserve" />
</jsp:include>
<div class="qnm-page qnm-transit-reserve">
  <h1>Transit Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Transit ref</th>
      <th>Country code</th>
      <th>Voyage ref</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitReserve.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReserve.transitRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReserve.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitReserve.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitReserve.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
