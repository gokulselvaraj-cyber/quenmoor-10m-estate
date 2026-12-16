<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-reserve-list: transit reserve ahead of the audit cut-off --%>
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
  <c:if test="${transitReserve.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReserve.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitReserve.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitReserve.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitReserve.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitReserve.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(transitReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReserve.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReserve.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitReserve.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReserve.countryCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitReserve.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReserve.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReserve.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReserve.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reserve.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitReserve.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(transitReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${transitReserve.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reserve.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitReserve.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${transitReserve.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitReserve.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitReserve.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReserve.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitReserve.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitReserve.reserveNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitReserve.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitReserve.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReserve.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReserve.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReserve.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reserve.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
