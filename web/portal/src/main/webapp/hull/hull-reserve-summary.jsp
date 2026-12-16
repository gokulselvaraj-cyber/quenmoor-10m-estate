<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-reserve-summary: hull reserve ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Reserve" />
</jsp:include>
<div class="qnm-page qnm-hull-reserve">
  <h1>Hull Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Hull ref</th>
      <th>Treaty ref</th>
      <th>Port of discharge</th>
      <th>Vessel name</th>
      <th>Priority</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullReserve.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(hullReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${hullReserve.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullReserve.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullReserve.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReserve.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReserve.priority}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
