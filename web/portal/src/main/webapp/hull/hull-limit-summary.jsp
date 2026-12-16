<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-limit-summary: hull limit when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Limit" />
</jsp:include>
<div class="qnm-page qnm-hull-limit">
  <h1>Hull Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Hull ref</th>
      <th>Created ts</th>
      <th>Created by</th>
      <th>Status code</th>
      <th>Cancelled flag</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullLimit.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-limit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.hullRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.limitNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLimit.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLimit.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLimit.hullRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-limit.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.limitNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-limit.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(hullLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullLimit.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullLimit.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${hullLimit.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLimit.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullLimit.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullLimit.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
