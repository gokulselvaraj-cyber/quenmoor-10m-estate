<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-peril-summary: transit peril for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Peril" />
</jsp:include>
<div class="qnm-page qnm-transit-peril">
  <h1>Transit Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Transit ref</th>
      <th>Created by</th>
      <th>Port of loading</th>
      <th>Peril code</th>
      <th>Approved flag</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitPeril.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitPeril.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPeril.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-peril.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPeril.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-peril.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPeril.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitPeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPeril.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPeril.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPeril.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-peril.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPeril.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-peril.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPeril.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPeril.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPeril.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPeril.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-peril.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitPeril.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-peril.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPeril.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
