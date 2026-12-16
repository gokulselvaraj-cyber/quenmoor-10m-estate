<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-reserve-list: hull reserve for the claims handler queue --%>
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
  <c:if test="${hullReserve.reserveNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReserve.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReserve.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReserve.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullReserve.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullReserve.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullReserve.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReserve.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReserve.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReserve.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReserve.reserveNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReserve.reserveNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReserve.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullReserve.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullReserve.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullReserve.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reserve.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullReserve.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullReserve.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${hullReserve.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullReserve.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reserve.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
