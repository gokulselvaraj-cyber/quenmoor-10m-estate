<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-excess-summary: offshore excess when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Excess" />
</jsp:include>
<div class="qnm-page qnm-offshore-excess">
  <h1>Offshore Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Offshore ref</th>
      <th>Voyage ref</th>
      <th>Currency code</th>
      <th>Container count</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreExcess.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.vesselName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.excessNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreExcess.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExcess.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreExcess.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExcess.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
