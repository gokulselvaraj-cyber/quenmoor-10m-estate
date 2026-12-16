<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-container-edit: project container so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Container" />
</jsp:include>
<div class="qnm-page qnm-project-container">
  <h1>Project Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Project ref</th>
      <th>Quantity</th>
      <th>Reserve amount</th>
      <th>Peril code</th>
      <th>Effective date</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectContainer.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-container.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectContainer.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${projectContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectContainer.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-container.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectContainer.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectContainer.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectContainer.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-container.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectContainer.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
