<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-treaty-edit: transit treaty after the broker amends the slip --%>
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
  <c:if test="${transitTreaty.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(transitTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${transitTreaty.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(transitTreaty.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTreaty.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitTreaty.treatyNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyNo}</span>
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
  <c:if test="${transitTreaty.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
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
  <c:if test="${transitTreaty.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTreaty.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(transitTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTreaty.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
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
    <c:when test="${transitTreaty.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTreaty.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${transitTreaty.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-treaty.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitTreaty.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-treaty.created-by.notice" />
    </div>
  </c:if>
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
  <c:if test="${transitTreaty.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-treaty.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
