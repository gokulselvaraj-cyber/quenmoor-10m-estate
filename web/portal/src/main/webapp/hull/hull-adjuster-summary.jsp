<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-adjuster-summary: hull adjuster so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Adjuster" />
</jsp:include>
<div class="qnm-page qnm-hull-adjuster">
  <h1>Hull Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Hull ref</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullAdjuster.adjusterNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAdjuster.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAdjuster.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAdjuster.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAdjuster.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAdjuster.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullAdjuster.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-adjuster.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAdjuster.adjusterNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAdjuster.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
