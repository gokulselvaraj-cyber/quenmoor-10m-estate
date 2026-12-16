<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-limit-edit: marine limit for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Limit" />
</jsp:include>
<div class="qnm-page qnm-marine-limit">
  <h1>Marine Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Marine ref</th>
      <th>Port of loading</th>
      <th>Broker ref</th>
      <th>Treaty ref</th>
      <th>Remarks</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineLimit.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-limit.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLimit.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
