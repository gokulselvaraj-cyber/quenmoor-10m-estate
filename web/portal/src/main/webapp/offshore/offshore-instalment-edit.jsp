<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-instalment-edit: offshore instalment when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Instalment" />
</jsp:include>
<div class="qnm-page qnm-offshore-instalment">
  <h1>Offshore Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Offshore ref</th>
      <th>Insured name</th>
      <th>Updated ts</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreInstalment.voyageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInstalment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInstalment.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-instalment.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-instalment.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(offshoreInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:if test="${offshoreInstalment.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-instalment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-instalment.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInstalment.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInstalment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
