<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-limit-list: marine limit once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineLimit.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineLimit.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.limitNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.limitNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.updatedTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.limitNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.limit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineLimit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${marineLimit.limitNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLimit.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLimit.limitNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLimit.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLimit.updatedTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
