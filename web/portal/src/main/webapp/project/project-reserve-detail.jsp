<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-reserve-detail: project reserve for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Reserve" />
</jsp:include>
<div class="qnm-page qnm-project-reserve">
  <h1>Project Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Project ref</th>
      <th>Container count</th>
      <th>Created ts</th>
      <th>Gross amount</th>
      <th>Quantity</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectReserve.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectReserve.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectReserve.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectReserve.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reserve.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReserve.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReserve.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reserve.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReserve.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReserve.netAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReserve.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reserve.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectReserve.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reserve.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectReserve.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reserve.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectReserve.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectReserve.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(projectReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${projectReserve.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reserve.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReserve.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReserve.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reserve.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(projectReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${projectReserve.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reserve.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectReserve.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectReserve.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${projectReserve.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reserve.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReserve.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReserve.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReserve.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReserve.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReserve.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectReserve.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
