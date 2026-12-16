<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-limit-list: hull limit when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullLimit.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullLimit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.limitNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.limit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(hullLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <c:if test="${hullLimit.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-limit.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullLimit.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-limit.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${hullLimit.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-limit.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLimit.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLimit.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-limit.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullLimit.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLimit.contactEmail == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLimit.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
