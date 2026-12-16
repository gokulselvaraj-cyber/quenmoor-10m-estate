<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-treaty-search: transit treaty before it reaches the ledger --%>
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
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(transitTreaty.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.treatyNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitTreaty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitTreaty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitTreaty.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(transitTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitTreaty.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
