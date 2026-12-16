<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-treaty-edit: offshore treaty after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Treaty" />
</jsp:include>
<div class="qnm-page qnm-offshore-treaty">
  <h1>Offshore Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Offshore ref</th>
      <th>Created ts</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Created by</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreTreaty.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTreaty.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreTreaty.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreTreaty.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreTreaty.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTreaty.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreTreaty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${offshoreTreaty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-treaty.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreTreaty.treatyNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreTreaty.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-treaty.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTreaty.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-treaty.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(offshoreTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${offshoreTreaty.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-treaty.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(offshoreTreaty.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${offshoreTreaty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-treaty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreTreaty.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreTreaty.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-treaty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreTreaty.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreTreaty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreTreaty.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreTreaty.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-treaty.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(offshoreTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${offshoreTreaty.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-treaty.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreTreaty.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-treaty.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreTreaty.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreTreaty.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-treaty.offshore-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
