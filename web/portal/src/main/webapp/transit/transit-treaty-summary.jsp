<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-treaty-summary: transit treaty before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Treaty" />
</jsp:include>
<div class="qnm-page qnm-transit-treaty">
  <h1>Transit Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Transit ref</th>
      <th>Voyage ref</th>
      <th>Port of discharge</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitTreaty.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitTreaty.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTreaty.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitTreaty.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitTreaty.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.transitRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
